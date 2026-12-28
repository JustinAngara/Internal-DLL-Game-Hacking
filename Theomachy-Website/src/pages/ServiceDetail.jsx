import { useParams, Link } from 'react-router-dom';
import styled from 'styled-components';
import { services, serviceBySlug } from '../data/services.js';
import NotFound from './NotFound.jsx';

const Page = styled.article`
  padding-top: var(--sp-2);
`;

const Crumb = styled.p`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  letter-spacing: 0.06em;
  color: var(--paper-faint);
  margin-bottom: var(--sp-6);

  a {
    color: var(--paper-dim);
    transition: color var(--dur) var(--ease);
  }

  a:hover {
    color: var(--bronze-bright);
  }
`;

const Masthead = styled.header`
  position: relative;
  padding-top: var(--sp-5);
  padding-bottom: var(--sp-6);
  border-bottom: 1px solid var(--line);
`;

const IndexMark = styled.p`
  font-family: var(--font-mono);
  font-size: var(--text-sm);
  color: var(--bronze);
  letter-spacing: 0.1em;
  margin-bottom: var(--sp-3);
`;

const Name = styled.h1`
  font-family: var(--font-display);
  font-weight: 400;
  font-size: var(--text-2xl);
  line-height: 1;
  letter-spacing: -0.03em;
  color: var(--paper);
`;

const Markers = styled.div`
  margin-top: var(--sp-5);
  display: flex;
  align-items: center;
  flex-wrap: wrap;
  gap: var(--sp-4);
`;

const Role = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-sm);
  color: var(--paper);
`;

const Tagline = styled.p`
  margin-block: var(--sp-7);
  max-width: 30ch;
  font-family: var(--font-display);
  font-size: var(--text-lg);
  font-weight: 400;
  line-height: 1.28;
  letter-spacing: -0.01em;
  color: var(--paper);
`;

const Body = styled.div`
  display: grid;
  grid-template-columns: minmax(0, 1.55fr) minmax(0, 1fr);
  gap: var(--sp-8);
  align-items: start;

  @media (max-width: 54rem) {
    grid-template-columns: 1fr;
    gap: var(--sp-7);
  }
`;

const Prose = styled.div`
  max-width: var(--measure);
`;

const Label = styled.h2`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  letter-spacing: 0.16em;
  text-transform: uppercase;
  color: var(--paper-faint);
  margin-bottom: var(--sp-3);
`;

const Summary = styled.p`
  font-size: var(--text-md);
  line-height: var(--leading-snug);
  color: var(--paper);
  margin-bottom: var(--sp-5);
`;

const Para = styled.p`
  color: var(--paper-dim);
  margin-bottom: var(--sp-4);
`;

const Aside = styled.aside`
  position: sticky;
  top: calc(var(--header-h) + var(--sp-5));
  display: flex;
  flex-direction: column;
  gap: var(--sp-6);
  padding: var(--sp-6);
  background: var(--ink-raised);
  border: 1px solid var(--line);
  border-radius: var(--radius-lg);

  @media (max-width: 54rem) {
    position: static;
  }
`;

const Block = styled.section`
  display: flex;
  flex-direction: column;

  & + & {
    padding-top: var(--sp-6);
    border-top: 1px solid var(--line);
  }
`;

const List = styled.ul`
  display: flex;
  flex-direction: column;
  gap: var(--sp-3);

  li {
    position: relative;
    padding-left: var(--sp-5);
    font-size: var(--text-sm);
    color: var(--paper-dim);
  }

  li::before {
    content: '';
    position: absolute;
    left: 0;
    top: 0.6em;
    width: 6px;
    height: 1px;
    background: var(--bronze);
  }
`;

const States = styled.ol`
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  gap: var(--sp-2);
`;

const State = styled.li`
  font-family: var(--font-mono);
  font-size: 0.72rem;
  letter-spacing: 0.04em;
  color: var(--paper-dim);
  padding: 0.25em 0.55em;
  border: 1px solid var(--line-strong);
  border-radius: var(--radius);

  &:not(:last-child)::after {
    content: '→';
    margin-left: calc(var(--sp-2) + 0.1em);
    color: var(--bronze);
  }
`;

const RelatedRole = styled.span`
  font-size: var(--text-xs);
  color: var(--paper-faint);
`;

const Related = styled.ul`
  display: flex;
  flex-direction: column;
  gap: var(--sp-3);

  li {
    display: flex;
    flex-direction: column;
    gap: 0.1em;
  }

  a {
    font-family: var(--font-display);
    font-size: var(--text-md);
    color: var(--paper);
    width: fit-content;
    transition: color var(--dur) var(--ease);
  }

  a:hover {
    color: var(--bronze-bright);
  }
`;

const PagerName = styled.span`
  font-family: var(--font-display);
  font-size: var(--text-md);
  color: var(--paper);
  transition: color var(--dur) var(--ease);
`;

const Pager = styled.nav`
  margin-top: var(--sp-8);
  padding-top: var(--sp-5);
  border-top: 1px solid var(--line);
  display: flex;
  justify-content: space-between;
  gap: var(--sp-4);
`;

const PagerLink = styled(Link)`
  display: flex;
  flex-direction: column;
  gap: 0.2em;
  text-align: ${(p) => (p.$next ? 'right' : 'left')};
  transition: color var(--dur) var(--ease);

  &:hover ${PagerName} {
    color: var(--bronze-bright);
  }
`;

const PagerDir = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  color: var(--bronze);
  letter-spacing: 0.08em;
`;

const ServiceDetail = () => {
  const { slug } = useParams();
  const service = serviceBySlug(slug);

  if (!service) return <NotFound />;

  const idx = services.findIndex((s) => s.slug === slug);
  const prev = services[(idx - 1 + services.length) % services.length];
  const next = services[(idx + 1) % services.length];
  const related = service.related.map(serviceBySlug).filter(Boolean);

  return (
    <Page>
      <Crumb>
        <Link to="/services">Services</Link>
        <span aria-hidden="true"> / </span>
        <span>{service.name}</span>
      </Crumb>

      <Masthead>
        <IndexMark>{service.index}</IndexMark>
        <Name>{service.name}</Name>
        <Markers>
          <Role>{service.role}</Role>
        </Markers>
      </Masthead>

      <Tagline>{service.lead}</Tagline>

      <Body>
        <Prose>
          <Label>Summary</Label>
          <Summary>{service.summary}</Summary>
          {service.description.map((para, i) => (
            <Para key={i}>{para}</Para>
          ))}
        </Prose>

        <Aside>
          <Block>
            <Label as="h2">Responsibilities</Label>
            <List>
              {service.responsibilities.map((item) => (
                <li key={item}>{item}</li>
              ))}
            </List>
          </Block>

          {service.stateMachine && (
            <Block>
              <Label as="h2">Session states</Label>
              <States>
                {service.stateMachine.map((state) => (
                  <State key={state}>{state}</State>
                ))}
              </States>
            </Block>
          )}

          {related.length > 0 && (
            <Block>
              <Label as="h2">Works with</Label>
              <Related>
                {related.map((r) => (
                  <li key={r.slug}>
                    <Link to={`/services/${r.slug}`}>{r.name}</Link>
                    <RelatedRole>{r.role}</RelatedRole>
                  </li>
                ))}
              </Related>
            </Block>
          )}
        </Aside>
      </Body>

      <Pager aria-label="Services">
        <PagerLink to={`/services/${prev.slug}`}>
          <PagerDir>← {prev.index}</PagerDir>
          <PagerName>{prev.name}</PagerName>
        </PagerLink>
        <PagerLink to={`/services/${next.slug}`} $next>
          <PagerDir>{next.index} →</PagerDir>
          <PagerName>{next.name}</PagerName>
        </PagerLink>
      </Pager>
    </Page>
  );
};

export default ServiceDetail;
